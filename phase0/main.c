#include <stdio.h>
#include "greeting.h"

int main(void)
{
    int result;

    showWelcome();
    result = addTwoNumbers(5, 7);
    printf("5 + 7 = %d\n", result);

    return 0;
}