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
void printIntArray(int * arr, int length);
int doesCreateLoop(char * map, int x, int y, int len, int width, int height);

int main() {
    FILE * fptr = fopen("daySixInput.txt", "r");
    char input[1000000];
    int sum = 0;
    

    int width = 0;
    int height = 0;
    char map[10000];

    if (fptr == NULL) {
        printf("sorry can't open\n");
        return 1;
    }
    char c;

    int x;
    int y;
    while (1) {
        c = fgetc(fptr);

        if (c == EOF) {height++; break;}
        if (c == '^') {y = height; x = width;}
        if (c == '\n') {height++; width = 0; continue;}
        width++;
        printf("adding char %c to index %d\n", c, sum);
        map[sum] = c;
        sum++;
    }

    int ans = 0;

    for (int i = 0; i < sum; i++) {
        if (map[sum] != '#' && map[sum] != '^') {
            printf("checking index %d\n", i);
            char * newMap = malloc(sum);
            memcpy(newMap, map, sum);
            newMap[i] = '#';
            ans += doesCreateLoop(newMap, x, y, sum, width, height);
        }
    }

    printf("ans %d\n", ans);
    
    

}

int doesCreateLoop(char * map, int x, int y, int len, int width, int height) {

    int direction = 0;
    int * checkedAreas = calloc(len * 5, sizeof(int));
    //index, up, right, down, left

    while (1) {
        int newX = x;
        int newY = y;
        int placementIndex = ((y * width) + x) * 5;
        if (direction == 0) {newY--;}
        if (direction == 1) {newX++;}
        if (direction == 2) {newY++;}
        if (direction == 3) {newX--;}

        if (newX < 0 || newX >= width) {return 0;}
        if (newY < 0 || newY >= height) {return 0;}

    
        int index = (newY * width) + newX;
        
        if (map[index] == '#') {
            //don't move, just change direction
            direction = (direction + 1) % 4;
            //printf("changed direction + %d\n", direction);
        } else {
            x = newX;
            y = newY;
            placementIndex = index * 5;
        }
            //if we havent been here before then add it to the array
            if (checkedAreas[placementIndex] == 0) {
                checkedAreas[placementIndex] = 1;
                checkedAreas[placementIndex + direction + 1] = 1;
                continue;
            }

            //if we have, check if we have travelled in the same direction before
            if (checkedAreas[placementIndex + direction + 1] == 1) {
                printf("did!!\n  we are at index %d facing direction %d. placement in dex %d\n x %d y %d\n", index, direction, placementIndex,x ,y );
                return 1;
            }

            //if none of those are true, just simply add our direction to the arr.
            checkedAreas[placementIndex + direction + 1] = 1;

            
        

        //printf("%d %d\n", x, y);
    }
}











void printIntArray(int * arr, int length) {
    for (int i = 0; i < length; i++) {
        printf("%d, ", arr[i]);
    }
    printf("\n");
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