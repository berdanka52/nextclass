#ifndef MAIN_HEADER
#define MAIN_HEADER


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CLASS_AMOUNT 10
#define MAX_CLASS_LENGTH 64

typedef struct {
	char name[64];
	int time;
	int wday;

} Class;

Class* classArray[MAX_CLASS_AMOUNT]; // Total amount of classs loaded from the file
char line[MAX_CLASS_LENGTH]; // Maximum char length of one class (including the priority number of classs)

int classAmount = 0; // This variable is used internally by the program while calculating the amount of classs in the file

typedef enum {
	LIST, ADD, DELETE
} menu_choice;

typedef enum {
	READ, APPEND, WRITE
} file_choice;

FILE* fileUse(int file_choice);

void fileRead();

Class* askForClass();

void addClass(Class* class);
void listClasss(); 
void deleteClass(); 
#endif
