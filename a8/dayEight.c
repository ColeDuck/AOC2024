#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>

int comp(const void* a,const void* b);
int countAmount(int check, int * arr, int length);
char * removeCharsBeforeIndex(char * string, int index, int length);
int countIntsInArray(int check, int * arr, int length);
int checkDirection(int index, int width, int height, int xDiff, int yDiff, char * match, int matchLength, char * arr);
uint64_t * readLineOfNumbers(FILE * fptr, int * arrLength, char * delimiter);
int getIndexOfNumInArray(int * arr, int arrLength, int startingIndex, int match);
void printIntArray(int * arr, int length);
int getBit(uint64_t num, int bitWanted);
int intLength(int value);
int * convertNumberToBase(uint64_t num, int base, int arrLength);
void printUInt64Array(uint64_t * arr, int length);
void addAntinodes(char * map, int width, int height, int * antinodeMap, int currIndex, int * sum);

int main() {
    FILE * fptr = fopen("dayEightInput.txt", "r");
    char input[1000000];
    int length = 0;
    int sum = 0;
    int width = 0;
    int height = 0;

    if (fptr == NULL) {
        printf("sorry can't open\n");
        return 1;
    }

    while (1) {
        char c = fgetc(fptr);
        if (c == EOF) {break;}
        if (c == '\n') {height++; width = 0; continue;}
        input[length] = c;
        length++;
        width++;
    }

    

    height++;
    printf("%d %d\n", width, height);

    int * antinodeMap = calloc(width * height, sizeof(int));

    for (int i = 0; i < length; i++) {
        if (input[i] == '.') {continue;}
        addAntinodes(input, width, height, antinodeMap, i, &sum);
    }

    //print map
    for (int i = 0; i < length; i++) {

        if (i % width == 0) {
            printf("\n");
        }

        if (antinodeMap[i] == 0) {
            printf(".");
        } else {
            printf("#");
        }
    }

    printf("%d\n", sum);
    return 0;
}

void addAntinodes(char * map, int width, int height, int * antinodeMap, int currIndex, int * sum) {
    char currNode = map[currIndex];
    int ny = currIndex / width;
    int nx = currIndex - (width * ny);

    for (int i = 0; i < (width * height); i++) {
        if (i == currIndex) {continue;}
        if (map[i] != currNode) {continue;}

        //compute difference
        int tny = i / width;
        int tnx = i - (width * tny);

        int dx = tnx - nx;
        int dy = tny - ny;

        int antx = tnx;
        int anty = tny;

        while (1) {
            if (antx < 0 || antx >= width) {break;}
            if (anty < 0 || anty >= height) {break;}

            int antIndex = (anty * width) + antx;
            if (antinodeMap[antIndex] == 0) {antinodeMap[antIndex] = 1; *sum += 1;}

            antx += dx;
            anty += dy;
        }
    }
}

int getBit(uint64_t num, int bitWanted) {
    uint64_t shifted = num >> bitWanted;
    return shifted & 1;
}

int intLength(int value) {
  int l=1;
  while(value>9){ l++; value/=10; }
  return l;
}

int * convertNumberToBase(uint64_t num, int base, int arrLength) {
    int * arr = malloc(arrLength * sizeof(int));
    int tracker = 0;

    for (int i = arrLength - 1; i >= 0; i--) {
        uint64_t factor = pow(base, i);
        arr[tracker] = (num / factor);
        num -= (arr[tracker] * factor);
        tracker++;
    }

    return arr;
}

void printIntArray(int * arr, int length) {
    for (int i = 0; i < length; i++) {
        printf("%d, ", arr[i]);
    }
    printf("\n");
}

void printUInt64Array(uint64_t * arr, int length) {
    for (int i = 0; i < length; i++) {
        printf("%llu, ", arr[i]);
    }
    printf("\n");
}

int getIndexOfNumInArray(int * arr, int arrLength, int startingIndex, int match) {
    for (int i = startingIndex; i < arrLength; i++) {
        if (arr[i] == match) {return i;}
    }

    return -1;
}

char * removeCharsBeforeIndex(char * string, int index, int length) {
    int maxLength = length - index;
    char * returned = malloc(maxLength + 1);
    if (returned == NULL) {
        printf("I'm null for some reason\n");
        return malloc(1);
    }
    for (int i = index; i < length; i++) {
        returned[abs(index - i)] = string[i];
    }

    returned[maxLength] = '\0';

    return returned;
}

uint64_t * readLineOfNumbers(FILE * fptr, int * arrLength, char * delimiter) {
    uint64_t * storage = malloc(sizeof(uint64_t) * 1000);
    char * tokens = malloc(1000);
    char buffer[1000];

    if (fgets(buffer, sizeof(buffer), fptr) == NULL) {return NULL;}
    tokens = strtok(buffer, delimiter);
    char * fuckyou;
    storage[0] = strtoull(tokens, &fuckyou, 10);

    int length = 1;

    while (1) {
        char * currNum = strtok(NULL, delimiter);
        if (currNum == NULL) {
            break;
        }
        storage[length] = strtoull(currNum, &fuckyou, 10);
        length++;
    }

    *arrLength = length;
    return storage;
}

int countIntsInArray(int check, int * arr, int length) {
    int sum = 0;
    for (int i = 0; i < length; i++) {
        if (check == arr[i]) {
            sum++;
        }
    }

    return sum;
}

int comp(const void* a,const void* b) {
  	return *(int*)a - *(int*)b;
}