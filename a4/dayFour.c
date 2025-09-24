#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int comp(const void* a,const void* b);
int countAmount(int check, int * arr, int length);
char * removeCharsBeforeIndex(char * string, int index, int length);
int countIntsInArray(int check, int * arr, int length);
int checkDirection(int index, int width, int height, int xDiff, int yDiff, char match, int matchLength, char * arr);
int checkForX(int index, int width, int height, char * arr);

int main() {
    FILE * fptr = fopen("dayFourInput.txt", "r");
    char input[1000000];

    if (fptr == NULL) {
        printf("sorry can't open\n");
        return 1;
    }

    int width = 0;
    int height = 0;
    int c;
    int length = 0;
    while (1) {
        c = fgetc(fptr);
        if (c == EOF) {height++;break;}
        if (c == '\n') {
            height++;
            width = 0;
            continue;
        }
        
        width++;
        input[length] = (char)c;
        length++;
    }

    int sum = 0;
    for (int i = 0; i < length; i++) {
        if (input[i] != 'A') {continue;}
        sum += checkForX(i, width, height, input);
    }

    printf("%d\n", sum);

}

int checkForX(int index, int width, int height, char * arr) {
    if (arr[index] != 'A') {return 0;}

    char bottomRightCheck = 'P';
    char topRightCheck = 'P';
    

    //check top left
    if (checkDirection(index, width, height, -1, 1, 'M', 1, arr)) {bottomRightCheck = 'S';}
    if (checkDirection(index, width, height, -1, 1, 'S', 1, arr)) {bottomRightCheck = 'M';}
    //check bottom right
    if (!checkDirection(index, width, height, 1, -1, bottomRightCheck, 1, arr)) {return 0;}

    //check bottom left
    if (checkDirection(index, width, height, -1, -1, 'M', 1, arr)) {topRightCheck = 'S';}
    if (checkDirection(index, width, height, -1, -1, 'S', 1, arr)) {topRightCheck = 'M';}
    //check top right
    if (!checkDirection(index, width, height, 1, 1, topRightCheck, 1, arr)) {return 0;}
    return 1;
}

int checkDirection(int index, int width, int height, int xDiff, int yDiff, char match, int matchLength, char * arr) {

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
        if (arr[index] != match) {return 0;}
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

int * readLineOfNumbers(FILE * fptr, int * arrLength) {
    int * storage = malloc(sizeof(int) * 1000);
    char * tokens = malloc(1000);
    char buffer[1000];

    fgets(buffer, sizeof(buffer), fptr);
    tokens = strtok(buffer, " ");
    storage[0] = atoi(tokens);

    int length = 1;

    while (1) {
        char * currNum = strtok(NULL, " ");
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