#include <stdio.h>
#include <string.h>
#include "utils.h"
// It check and convert everything to integer and return the value
#include <ctype.h>
#include <stdlib.h>
#include "config.h"
#include <time.h>

void readLine(char *buffer, int size) {
    int length;
    int ch;

    /* 1. read a line with fgets */

if (fgets(buffer, size, stdin) == NULL){
    buffer[0] = '\0';
    return;
    }
    /* 2. find where the newline is */

    length = strcspn(buffer, "\r\n");
    /* 3. if newline found, replace it with '\0' */
if (buffer[length] == '\n' || buffer[length] == '\r') {
        buffer[length] = '\0';
    } 
    else {
        /* 4. otherwise, throw away the leftover characters */
        while ((ch = getchar()) != '\n' && ch != EOF);
    }
}

//  ye user ka menu input ko check kar rahan hain agar user nei galat input dala to bar bar pucha ga ke wapsi enter karo 
int readInt(const char *prompt, int min, int max)
{
    char line[Line_Size];
    char extra;
    int value;

    while (1)
    {
        printf("%s", prompt);
        readLine(line, sizeof(line));

        if (strlen(line) > MAX_INT_DIGITS)
        {
            printf("Invalid input. Too many digits.\n");
            continue;
        }

        if (sscanf(line, "%d %c", &value, &extra) == 1)
        {
            if (value >= min && value <= max)
            {
                return value;
            }
            else
            {
                printf("Please enter a number between %d and %d.\n", min, max);
            }
        }
        else
        {
            printf("Invalid input. Please enter a valid whole number.\n");
        }
    }
}

/* User se valid decimal number leta hai, range check karta hai aur value return karta hai. */

double readDouble(const char *prompt, double min, double max)
{
    char line[Line_Size];
    int i;
    int valid;
    int dots;
    int digits;
    double value;

    while (1)
    {
        printf("%s", prompt);
        readLine(line, sizeof(line));

        /* 1. valid = 1, dots = 0, digits = 0 */
        valid = 1;
        dots = 0;
        digits = 0;

        /* 2. empty or longer than MAX_INT_DIGITS: valid = 0 */
        if (strlen(line) == 0 || strlen(line) > MAX_INT_DIGITS){
            valid = 0;
        }
        /* 3. loop over each character:
        digit -> digits++
        '.'   -> dots++
        other -> valid = 0 */

        for (i = 0; line[i] != '\0'; i++)
        {
            if (isdigit((unsigned char)line[i]))
            {
                digits++;
            }
            else if (line[i] == '.')
            {
                dots++;
            }
            else
            {
                valid = 0;
                break;
            }
        }

        /* 4. if dots > 1 or digits == 0: valid = 0 */
        if (dots > 1 || digits == 0){
            valid = 0;
        }
        /* 5. if valid: value = atof(line); if in range, return value;
            otherwise print the range message */
        if (valid)
        {
            value = atof(line);
            if (value >= min && value <= max)
            {
                return value;
            }
            else
            {
                printf("Please enter a number between %.2f and %.2f.\n", min, max);
            }
        }
        else
        {
            printf("Invalid input. Please enter a valid decimal number.\n");
        }
    }
}

// User se yes/no input leta hai aur 1 ya 0 return karta hai.
int readYesNo(const char *prompt){
    char line[Line_Size];
    char answer;

    while(1){
        printf("%s", prompt);
        readLine(line, sizeof(line));

        /* 1. if the line is exactly 1 character long: */
        /*      answer = lowercase version of line[0]   */
        /*      if answer is 'y', return 1              */
        /*      if answer is 'n', return 0              */

        if(strlen(line) == 1){
            answer = tolower((unsigned char)line[0]);
            if(answer == 'y'){
                return 1;
            }
            else if(answer == 'n'){
                return 0;
            }
        }
        printf("Please enter y or n.\n");
    }
}

/* Phone number check karta hai: 11 digits, '03' se start aur digits only. */

int isValidPhone(const char *phone)
{
    int i;

    if (strlen(phone) != Phone_Number_Length)
    {
        return 0;
    }

    if (phone[0] != '0' || phone[1] != '3')
    {
        return 0;
    }

    for (i = 0; i < Phone_Number_Length; i++)
    {
        if (!isdigit((unsigned char)phone[i]))
        {
            return 0;
        }
    }

    return 1;
}

int isValidName(const char *name)
{
    int i;
    int hasLetter = 0;   /* becomes 1 when we find a non-space character */

     /* 1. if the length is 0 or more than NAME_SIZE - 1: return 0 */
    if (strlen(name) == 0 || strlen(name) >= Name_Size)
    {
        return 0;
    }
    /* 2. loop over every character:
        if it is '|': return 0
        if it is not a space: hasLetter = 1 */
    
    for (i = 0; name[i] != '\0'; i++)
    {
        if (name[i] == '|')
        {
            return 0;
        }
        if (name[i] != ' ')
        {
            hasLetter = 1;
        }
    }

    /* 3. if hasLetter is still 0 (only spaces): return 0 */
    if (!hasLetter)
    {
        return 0;
    }

    /* 4. return 1 */
    return 1;
}

void trimSpaces(char *text)
{
    int start = 0;
    int end;
    int i;

    /* 1. position of the last character */
    end = (int)strlen(text) - 1;

    /* 2. cut trailing spaces */
    while (end >= 0 && text[end] == ' ')
    {
        text[end] = '\0';
        end--;
    }

    /* 3. count leading spaces */
    while (text[start] == ' ')
    {
        start++;
    }

    /* 4. slide the text left over the leading spaces */
    if (start > 0)
    {
        for (i = 0; text[i + start] != '\0'; i++)
        {
            text[i] = text[i + start];
        }
        text[i] = '\0';
    }
}
//  ye check karta hai ke dono string same hain ya nahi aur case insensitive hain
int equalsIgnoreCase(const char *a, const char *b)
{
    int i =0;
    /* 1. loop while BOTH a[i] and b[i] are not '\0' */
    while (a[i] != '\0' && b[i] != '\0')
    {
    /* 2. if lowercase of a[i] is not equal to lowercase of b[i]: return 0 */
    if (tolower((unsigned char)a[i]) != tolower((unsigned char)b[i]))
    {
        return 0;
    }
    i++;
    }
    return a[i] == b[i];
}
/* Money amount ko 2 decimal places tak round karta hai. */

double roundMoney(double amount)
{
    long long cents;
    
     /* 1. cents = (long long)(amount * 100 + 0.5);  */
    cents = (long long)(amount * 100 + 0.5);
    /* 2. return cents / 100.0; */
    return cents / 100.0;
}
/* Current date aur time ko required format mein buffer mein store karta hai. */

void getCurrentDateTime(char *buffer, int size){
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
     /* 3. strftime(buffer, size, "%Y-%m-%d %H:%M", info);*/
    strftime(buffer, size, "%Y-%m-%d %H:%M", tm_info);
}

void printLine(int length){
    for(int i = 0; i < length; i++){
        putchar('-');
    }
    putchar('\n');
}

void pauseScreen(void){
    char dummy[Line_Size];   /* the text is ignored, we only wait for Enter */

    printf("Press Enter to continue...");
    readLine(dummy, sizeof(dummy));
}

/* Checks whether an order status change is allowed. */
int isValidStatusChange(const char *current, const char *next)
{
    if (strcmp(current, Order_Status_Pending) == 0)
    {
        if (strcmp(next, Order_Status_Preparing) == 0 ||
            strcmp(next, Order_Status_Cancelled) == 0)
        {
            return 1;
        }

        return 0;
    }

    if (strcmp(current, Order_Status_Preparing) == 0)
    {
        if (strcmp(next, Order_Status_Completed) == 0 ||
            strcmp(next, Order_Status_Cancelled) == 0)
        {
            return 1;
        }

        return 0;
    }

    return 0;
}