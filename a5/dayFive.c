#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int comp(const void* a,const void* b);
int countAmount(int check, int * arr, int length);
char * removeCharsBeforeIndex(char * string, int index, int length);
int countIntsInArray(int check, int * arr, int length);
int checkDirection(int index, int width, int height, int xDiff, int yDiff, char * match, int matchLength, char * arr);
int * readLineOfNumbers(FILE * fptr, int * arrLength, char * delimiter);
int getIndexOfNumInArray(int * arr, int arrLength, int startingIndex, int match);
int isValidInput(int * input, int inputLength, int * beforeRule, int * afterRule, int ruleLength, int * j, int * i);
int getMiddleOfBadInput(int * input, int inputLength, int * beforeRule, int * afterRule, int ruleLength);
void printIntArray(int * arr, int length);

int main() {
    FILE * fptr = fopen("dayFiveInput.txt", "r");
    char input[1000000];
    int sum = 0;

    if (fptr == NULL) {
        printf("sorry can't open\n");
        return 1;
    }

    int * firstRule = malloc(sizeof(int) * 10000);
    int * secondRule = malloc(sizeof(int) * 10000);
    int rulesLength = 0;
    int * hmph;
    //scan in rules
    while (1) {
        if (rulesLength == 1176) {break;}
        if (fscanf(fptr, "%d | %d\n", &firstRule[rulesLength], &secondRule[rulesLength]) != 2) {break;}
        rulesLength++;
    }

    printf("%d\nrulelength\n", rulesLength);
    //go through inputs, make sure they are valid, and get the middle number of the valid ones
    printf("start\n\n\n");
    while (1) {
        int inputLength;
        int * currInput = readLineOfNumbers(fptr, &inputLength, ",");
        
        
        if (currInput == NULL) {break;}
        printIntArray(currInput, inputLength);
        sum += getMiddleOfBadInput(currInput, inputLength, firstRule, secondRule, rulesLength);
    }
    
    

    printf("%d\n", sum);

}

void printIntArray(int * arr, int length) {
    for (int i = 0; i < length; i++) {
        printf("%d, ", arr[i]);
    }
    printf("\n");
}

int getMiddleOfBadInput(int * input, int inputLength, int * beforeRule, int * afterRule, int ruleLength) {
    //printf("\n\nnew!\n");
    //printIntArray(input, inputLength);
    int swapsNeeded = 0;
    int * ourInput = malloc(sizeof(int) * inputLength);
    memcpy(ourInput, input, sizeof(int) * inputLength);

    int swapI;
    int swapJ;
    while (isValidInput(ourInput, inputLength, beforeRule, afterRule, ruleLength, &swapI, &swapJ) == 0) {
        int temp = ourInput[swapI];
        ourInput[swapI] = ourInput[swapJ];
        ourInput[swapJ] = temp;
        //printf("swapped %d with %d\n", ourInput[swapI], ourInput[swapJ]);
        swapsNeeded++;
    }

    if (swapsNeeded == 0) {return 0;}
    //printf("actually passed with %d swaps\n", swapsNeeded);
    //printIntArray(ourInput, inputLength);
    //printf("\n");
    //printf("returning %d\n", ourInput[inputLength / 2]);
    return ourInput[inputLength / 2];
}

int isValidInput(int * input, int inputLength, int * beforeRule, int * afterRule, int ruleLength, int * swapI, int * swapJ) {
    for (int i = 0; i < inputLength; i++) {
        int currNumber = input[i];
        //make sure we are valid to the right
        for (int j = i + 1; j < inputLength; j++) {
            int currCheckNumber = input[j];
            int currRuleIndex = 0;
            //scan left list for curr number
            while (1) {
                currRuleIndex = getIndexOfNumInArray(beforeRule, ruleLength, currRuleIndex, currCheckNumber);
                    
                if (currRuleIndex == -1) {break;}
                //check if we have currCheckNumber | currNumber as a rule, that would mean we have an invalid input
                //(because we have currNumber ... currCheckNumber in the input)
                //printf("our two numbers are %d %d, and I am giving this a pass!\n\n", currNumber, currCheckNumber);
                //printf("checking right, found rule %d | %d at indice %d\n", beforeRule[currRuleIndex], afterRule[currRuleIndex], currRuleIndex);
                if (afterRule[currRuleIndex] == currNumber) {*swapI = i; *swapJ = j; return 0;}
                currRuleIndex++;
            }
        }

        //make sure we are valid to the left
        for (int j = i - 1; j >= 0; j--) {
            int currCheckNumber = input[j];
            int currRuleIndex = 0;

            while (1) {
                currRuleIndex = getIndexOfNumInArray(afterRule, ruleLength, currRuleIndex, currCheckNumber);
                
                if (currRuleIndex == -1) {break;}
                //printf("checking left, found rule %d | %d\n", beforeRule[currRuleIndex], afterRule[currRuleIndex]);
                if (beforeRule[currRuleIndex] == currNumber) {*swapI = i; *swapJ = j; return 0;}
                //printf("our two numbers are %d %d, and I am giving this a pass!\n\n", currCheckNumber, currNumber);
                currRuleIndex++;
            }
        }
    }

    //if we made it here then we have a valid input, so find the middle number and return it.
    int middle = inputLength / 2;
    return input[middle];
}

int getIndexOfNumInArray(int * arr, int arrLength, int startingIndex, int match) {
    for (int i = startingIndex; i < arrLength; i++) {
        if (arr[i] == match) {return i;}
    }

    return -1;
}


int checkDirection(int index, int width, int height, int xDiff, int yDiff, char * match, int matchLength, char * arr) {

    int y = index / width;
    int x = index - (y * width);
    
    //loop until we reach the end of match, check if each word fits. move index by xDiff and yDiff.
    for (int i = 0; i < matchLength; i++) {
        x += xDiff;
        y += yDiff;
        if (x < 0 || x >= width) {return 0;}
        if (y < 0 || y >= height) {return 0;}

        //convert back to index
        index = (y * width);
        index += x;

        //now check if this matches our word.
        if (arr[index] != match[i]) {return 0;}
    }

    return 1;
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

int * readLineOfNumbers(FILE * fptr, int * arrLength, char * delimiter) {
    int * storage = malloc(sizeof(int) * 1000);
    char * tokens = malloc(1000);
    char buffer[1000];

    if (fgets(buffer, sizeof(buffer), fptr) == NULL) {return NULL;}
    tokens = strtok(buffer, delimiter);
    storage[0] = atoi(tokens);

    int length = 1;

    while (1) {
        char * currNum = strtok(NULL, delimiter);
        if (currNum == NULL) {
            break;
        }
        storage[length] = atoi(currNum);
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