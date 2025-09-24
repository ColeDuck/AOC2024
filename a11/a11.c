#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>
#include <time.h>

#define test "test.txt"
#define real "input.txt"

int comp(const void* a,const void* b);
int countIntsInArray(int check, int * arr, int arrLength);
int * readLineOfNumbers(FILE * fptr, int * arrLength, char * delimiter);
uint64_t * readLineOfNumbersToUint64(FILE * fptr, int * arrLength, char * delimiter);
int64_t * readLineOfNumbersToint64(FILE * fptr, int * arrLength, char * delimiter);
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
int getDirection (int key, int * dx, int * dy);
void printIntGrid(int * grid, int width, int height);
void printGrid(char * grid, int width, int height);



void figureOutStone(int64_t input, int64_t * outputOne, int64_t * outputTwo);

int length = 0;
uint64_t sum = 0;
int width = 0;
int height = 0;

typedef struct {
    int64_t value;
    int64_t resultOne;
    int64_t resultTwo;
} Diction;

typedef struct {
    int64_t value;
    int64_t amount;
} Stones;

Stones * blink(Stones * stones, int * amountOfStones);

Diction * dictions = NULL;
int amountOfDictions = 0;

int main() {

    clock_t start = clock();

    FILE * fptr = fopen(real, "r");

    if (fptr == NULL) {
        printf("sorry can't open\n");
        return 1;
    }



    int amountOfStones = 0;
    int64_t * input = readLineOfNumbersToint64(fptr, &amountOfStones, " ");
    Stones * stones = malloc(sizeof(Stones) * amountOfStones);

    for (int i = 0; i < amountOfStones; i++) {
        //convert input to stone type
        Stones newStone = {input[i], 1};
        stones[i] = newStone;
    }

    int iterations = 75;

    for (int i = 0; i < iterations; i++) {
        printf("\n\nBlink: %d\nCurrent Length: %d\n", i, amountOfStones);
        for (int j = 0; j < amountOfStones; j++) {
            //printf("%llu ", stones[j].value);
        }

        //printf("\n");

        Stones * temp = blink(stones, &amountOfStones);
        free(stones);
        stones = temp;
    }

    //printf("\n\nFinal array:\n");
    for (int j = 0; j < amountOfStones; j++) {
        sum += stones[j].amount;
    }

    printf("Total amount of stones: %llu\n\n", sum);

    clock_t end = clock();
    clock_t diff = end - start;
    printf("Total time to execute program: %fseconds\n", (float)diff / CLOCKS_PER_SEC);


    return 0;
}

Stones * blink(Stones * stones, int * amountOfStones) {
    int stonesLength = *amountOfStones;
    Stones * newStones = NULL;
    int newStonesLength = 0;

    for (int i = 0; i < stonesLength; i++) {
        Stones currStones = stones[i];
        int64_t answerOne = -1;
        int64_t answerTwo = -1;

        //check if we already have a solution for this
        for (int j = 0; j < amountOfDictions; j++) {
            Diction currDiction = dictions[j];
            if (currDiction.value == currStones.value) {
                answerOne = currDiction.resultOne;
                answerTwo = currDiction.resultTwo;
                //printf("%lld has diction with answers %lld %lld\n", currStones.value, answerOne, answerTwo);
                break;
            }
        }

        //if we aren't already in the dictionary, then we will add a new thing to it!
        if (answerOne == -1) {
            
            figureOutStone(currStones.value, &answerOne, &answerTwo);
            //printf("Creating new Diction for %lld: %lld %lld\n", currStones.value, answerOne, answerTwo);
            Diction newDiction = {currStones.value, answerOne, answerTwo};
            dictions = realloc(dictions, sizeof(Diction) * (amountOfDictions + 1));
            dictions[amountOfDictions] = newDiction;
            amountOfDictions++;
            //printf("amountOfDictions is now %d\n", amountOfDictions);
        }

        //check if we have already added this answer to the array
        for (int i = 0; i < newStonesLength; i++) {
            if (answerOne == -1 && answerTwo == -1) {break;}
            Stones checkStones = newStones[i];
            if (answerOne != -1 && checkStones.value == answerOne) {
                //printf("We already have %lld, so we are combining them together\n", answerOne);
                newStones[i].amount += currStones.amount;
                answerOne = -1;
            }
            if (answerTwo != -1 && checkStones.value == answerTwo) {
                //printf("We already have %lld, so we are combining them together\n", answerTwo);
                newStones[i].amount += currStones.amount;
                answerTwo = -1;
            }
        }

        //if we didn't find anything in the array then answerOne / Two will still be set to a value, so we need to create a new Stones object
        if (answerOne != -1) {
            Stones new = {answerOne, currStones.amount};
            newStones = realloc(newStones, (newStonesLength + 1) * sizeof(Stones));
            newStones[newStonesLength] = new;
            newStonesLength++;
        }

        //same thing for answer two
        if (answerTwo != -1) {
            Stones new = {answerTwo, currStones.amount};
            newStones = realloc(newStones, (newStonesLength + 1) * sizeof(Stones));
            newStones[newStonesLength] = new;
            newStonesLength++;
        }
    }
    
    *amountOfStones = newStonesLength;
    return newStones;
}

void figureOutStone(int64_t input, int64_t * outputOne, int64_t * outputTwo) {

    //if zero, set to one.
    if (input == 0) {
       
        *outputOne = 1;
        *outputTwo = -1;
        //printf("%lld is 0. %lld %lld\n", input, *outputOne, *outputTwo);

    //even length, split into 2
    } else if (int64Length(input) % 2 == 0) {
        int l = uint64Length(input);
        int s = l / 2;
        *outputOne = input / (pow(10, s));
        *outputTwo = input - (*outputOne * pow(10,s));
        //printf("%lld is even. %lld %lld\n", input, *outputOne, *outputTwo);
        
    //otherwise, multiply by 2024
    } else {

        *outputOne = input * 2024LLU;
        *outputTwo = -1;
        //printf("%lld is neither, %lld %lld\n", input, *outputOne, *outputTwo);
    }
}























void printGrid(char * grid, int width, int height) {
    
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%c", grid[i * width + j]);
        }
        printf("\n");
    }
}

void printIntGrid(int * grid, int width, int height) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%3d", grid[i * width + j]);
        }
        printf("\n");
    }
}

int getDirection (int key, int * dx, int * dy) {
    if (key == 0) {
        *dx = 0;
        *dy = -1;
    } else if (key == 1) {
        *dx = 1;
        *dy = 0;
    } else if (key == 2) {
        *dx = 0;
        *dy = 1;
    } else if (key == 3) {
        *dx = -1;
        *dy = 0;
    }
}

int toIndex(int x, int y) {
    return (y * width) + x;
}

char getFromGrid(int x, int y, char * grid) {
    int index = (width * y) + x;
    return grid[index];
}

char * readGrid(FILE * fptr) {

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

    width = w;
    height = h;
    length = l;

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

int uint64Length(uint64_t value) {
  int l=1;
  while(value>9){ l++; value/=10; }
  return l;
}

int int64Length(int64_t value) {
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

void printIntArray(int * arr, int arrLength) {
    for (int i = 0; i < arrLength; i++) {
        printf("%d, ", arr[i]);
    }
    printf("\n");
}

void printUInt64Array(uint64_t * arr, int arrLength) {
    for (int i = 0; i < arrLength; i++) {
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

char * removeCharsBeforeIndex(char * string, int index, int stringLength) {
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

uint64_t * readLineOfNumbersToUint64(FILE * fptr, int * arrLength, char * delimiter) {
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

int64_t * readLineOfNumbersToint64(FILE * fptr, int * arrLength, char * delimiter) {
    int64_t * storage = malloc(sizeof(int64_t) * 1000);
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

int * readLineOfNumbers(FILE * fptr, int * arrLength, char * delimiter) {
    int * storage = malloc(sizeof(int) * 1000);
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

int countIntsInArray(int check, int * arr, int arrLength) {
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