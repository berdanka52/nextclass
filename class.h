#ifndef MAIN_HEADER
#define MAIN_HEADER


#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CLASS_AMOUNT 10
#define MAX_CLASS_LENGTH 64
#define CLASS_LENGTH_MINS 40
#define BREAK_LENGTH_MINS 5
#define ROOM_NAME_LENGTH 5

typedef struct {
	char name[64];
	char room[8];
	int hour;
	int minute;
	int wday;

} Class;

Class* classArray[MAX_CLASS_AMOUNT]; // Total amount of classs loaded from the file
char line[MAX_CLASS_LENGTH]; // Maximum char length of one class (including the priority number of classs)

int classAmount = 0; // This variable is used internally by the program while calculating the amount of classs in the file

int displayNextClass = 0; // This variable is used internally to display the next class after the current one is determined

typedef enum {
	LIST, ADD, DELETE
} menu_choice;

typedef enum {
	READ, APPEND, WRITE
} file_choice;

FILE* fileUse(int file_choice);

int comp(const void *a, const void *b);

void fileRead();

Class* askForClass();

void addClass(Class* class);
void listClasses(); 
void deleteClass(); 
#endif
