#include <stdio.h>
#include "config.h"

// meein nei apne jo constant config.h mein banaya tha us ko test kiya yaha ke chal rahan hain ya nahi 
int main(void)
{
    printf("Max menu items: %d\n", Max_Menu_Items);
    printf("GST rate: %d\n", Max_GST_Rate);
    printf("Menu file: %s\n", File_Menu);
    printf("Status: %s\n", Order_Status_Pending);
    return 0;
}