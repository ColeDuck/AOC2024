#ifndef AOCHELPER_H
#define AOCHELPER_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include <time.h>

#define real "real.txt"
#define test "test.txt"

extern int width;
extern int height;
extern int length;
extern uint64_t sum;

uint64_t run();

int comp(const void* a,const void* b);
int countIntsInArray(int check, int * arr, int arrLength);
int * readLineOfNumbers(FILE * fptr, int * arrLength, char * delimiter);
uint64_t * readLineOfNumbersToUint64(FILE * fptr, int * arrLength, char * delimiter);
int64_t * readLineOfNumbersToint64(FILE * fptr, int * arrLength, char * delimiter);
char ** readLineOfStrings(FILE * fptr, int * arrLength, char * delimiter);
char * removeCharsBeforeIndex(char * string, int index, int stringLength);
int getIndexOfNumInArray(int * arr, int arrLength, int startingIndex, int match);
void printUInt64Array(uint64_t * arr, int arrLength);
void printIntArray(int * arr, int arrLength);
int * convertNumberToBase(uint64_t num, int base, int arrLength);
int intLength(int value);
int uint64Length(uint64_t value);
int int64Length(int64_t value);
int getBit(uint64_t num, int bitWanted);
char * readGrid(FILE * fptr);
char getFromGrid(int x, int y, char * grid);
int toIndex(int x, int y);
int toX(int index);
int toY(int index);
int getDirection (int key, int * dx, int * dy);
void printIntGrid(int * grid, int width, int height);
void printGrid(char * grid, int width, int height);
void shiftOver(int * arr, int * size);
int parseInt(char * string);
int mod(int n, int m);

#endif