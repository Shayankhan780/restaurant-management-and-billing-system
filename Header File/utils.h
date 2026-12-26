#ifndef UTILS_H
#define UTILS_H

void readLine(char *buffer, int size);

int readInt(const char *prompt, int min, int max);

double readDouble(const char *prompt, double min, double max);

int readYesNo(const char *prompt);

int isValidPhone(const char *phone);

int isValidName(const char *name);

void trimSpaces(char *text);

int equalsIgnoreCase(const char *a, const char *b);

double roundMoney(double amount);

void getCurrentDateTime(char *buffer, int size);

void printLine(int length);

void pauseScreen(void);

int isValidStatusChange(const char *current, const char *next);
#endif