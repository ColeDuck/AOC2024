#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>

#define test "test.txt"
#define real "input.txt"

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
char * readGrid(FILE * fptr, int * length, int * width, int * height);

int main() {
    FILE * fptr = fopen(real, "r");
    int length = 0;
    uint64_t sum = 0;
    int width = 0;
    int height = 0;

    if (fptr == NULL) {
        printf("sorry can't open\n");
        return 1;
    }

    char input[100000];
    char c;
    while (1) {
        c = fgetc(fptr);
        if (c == EOF) {break;}
        input[length] = c;
        //printf("%c", c);
        length++;
    }

    input[length] = '\0';

    //parse this into a new char array
    int formatted[100000];
    int formLength = 0;
    int numId = 0;

    for (int i = 0; i < length; i++) {
        //add numbers
        if (i % 2 == 0) {
            int toAdd = input[i] - '0';
            for (int j = 0; j < toAdd; j++) {
                formatted[formLength] = numId;
                formLength++;
            }
            numId++;
        }
        // add dots
        else {
            int toAdd = input[i] - '0';
            for (int j = 0; j < toAdd; j++) {
                formatted[formLength] = -1;
                formLength++;
            }
        }
    }


    printIntArray(formatted, formLength);

    int * compressed = malloc(formLength * sizeof(int));


    memcpy(compressed, formatted, sizeof(int) * formLength);
    //now we need to compress it by swapping files around
    int i = formLength - 1;
    while (1) {

        if (i < 0) {break;}

        if (formatted[i] == -1) {printf("%d, index %d skip\n", formatted[i], i); i--; continue;}

        //we have a number, find how big it is
        int fileLength = 1;
        int fileStart = i;
        int fileIndex = formatted[i];

        for (int j = fileStart - 1; j >= 0; j--) {
            if (formatted[j] != fileIndex) {break;}
            fileLength++;
        }

        int swapIndex = -1;
        //find available large enough space.
        int currLength = 0;
        for (int j = 0; j < formLength; j++) {

            if (compressed[j] == fileIndex) {
                currLength = -1;
                break;
            }

            if (compressed[j] != -1) {
                currLength = 0;
                continue;
            }

            currLength++;
            if (currLength == fileLength) {
                swapIndex = j;
                break;
            }
        }

        if (swapIndex == -1) {
            i -= fileLength;
            continue;
        }

        //swapIndex and fileStart are at the right
        printf("swapping %d at index %d to %d that is a size of %d\n\n", formatted[i], i, swapIndex, fileLength);
        
        for (int j = 0; j < fileLength; j++) {
            compressed[fileStart - j] = -1;
            compressed[swapIndex - j] = fileIndex;
        }

        i -= fileLength;
    }

    printIntArray(compressed, formLength);

    //add up
    for (int i = 0; i < formLength; i++) {
        if (compressed[i] == -1) {continue;}
        sum += (i * compressed[i]);
    }

    printf("%llu\n", sum);
    return 0;
}

char * readGrid(FILE * fptr, int * length, int * width, int * height) {

    int w = 0;
    int h = 0;
    int l = 0;

    char in[100000];

    while (1) {
        char c = fgetc(fptr);
        if (c == EOF) {break;}
        if (c == '\n') {h++; w = 0; continue;}
        in[l] = c;
        l++;
        w++;   
    }   

    h++;
    
    //convert to char *
    char * returned = malloc(l);
    for (int i = 0; i < l; i++) {
        returned[i] = in[i];
    }

    *width = w;
    *height = h;
    *length = l;

    return returned;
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