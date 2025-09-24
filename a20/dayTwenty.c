#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>

#define test "test.txt"
#define real "input.txt"
#define MAX_CHEATS 20000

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
void getDirection(int key, int currX, int currY, int * newX, int * newY, int * distance);
void printMaze(int * maze, int width, int height);

int getPyramidWidth(int tracker, int size);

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

    char * input = readGrid(fptr, &length, &width, &height);

    //convert to int array
    //wall = -1;
    //open space = 0
    //end = -2;

    int endX = 0;
    int endY = 0;
    int * maze = malloc(sizeof(int) * length);
    for (int i = 0; i < length; i++) {
        char c = input[i];
        if (c == '#') {
            maze[i] = -1;
        }
        else if (c == 'E') {
            endY = (i / width);
            endX = i - (endY * width);
            maze[i] = -2;
        } else {
            maze[i] = 0;
        }
    }

    printf("end is at %d %d\n", endX, endY);

    //calculate distance array
    int * distances = malloc(sizeof(int) * length);
    memcpy(distances, maze, sizeof(int) * length);
    printf("memcpy\n");
    int currX = endX;
    int currY = endY;
    int currDistance = 0;
    int currIndex = (currY * width) + currX;
    while (1) {
        //check cardinal directions for next area to go to. 
        //no need to worry for branches or anything because walls are always atleast one wall thick
        //and there are no branches in the input.

        //set the distance
        distances[currIndex] = currDistance;
        printf("index %d is %d\n", currIndex, distances[currIndex]);
        
        currIndex = (currY * width) + currX;

        printf("currently at %d: %d %d\n",currIndex, currX, currY);

        //check down
        if (distances[currIndex + width] == 0) {
            printf("zero is down. at index %d\n", (currIndex + width));
            currY++;
        //check right
        } else if (distances[currIndex + 1] == 0) {
            currX++;
        //check up
        } else if (distances[currIndex - width] == 0) {
            printf("zero is up. at index %d\n", (currIndex - width));
            currY--;
        //check left
        } else if (distances[currIndex - 1] == 0) {
            currX--;
        } else {
            //if there are no directions to go then we are at the end.
            distances[currIndex] = currDistance + 1;
            break;
        }

        currDistance++;
    }

    printMaze(distances, width, height);

    //index is the amount of distance saved, and the value is the amount of cheats that save that much
    int cheatsAmount[MAX_CHEATS] = { 0 };

    //okay we now have distances array, so now loop through every point and check around us in 8 directions and add to cheat array.
    for (int i = 0; i < length; i++) {
        int currPos = maze[i];
        if (currPos != 0) {continue;}

        int currDistance = distances[i];
        int currY = i / width;
        int currX = i - (currY * width);

        int newX;
        int newY;
        //loop over each direction and get the time it saves
        for (int j = 0; j < 841; j++) {
            int cheatDistance;
            getDirection(j, currX, currY, &newX, &newY, &cheatDistance);

            if (newX < 0 || newX >= width) {continue;}
            if (newY < 0 || newY >= height) {continue;}

            //printf("%d %d %d %d\n", currX, currY, newX, newY);
            int newIndex = (newY * width) + newX;
            int newPos = maze[newIndex];

            //printf("here\n");
            if (newPos == -1) {continue;}

            //calculate the distance between these

            int newDistance = distances[newIndex];

            int savedTime = (currDistance - newDistance) - cheatDistance;
            //printf("savedTime %d\n", savedTime);

            if (savedTime <= 0) {continue;}

            //printf("%d seconds saved by %d %d to %d %d\n You can see we went from %d to %d\n", savedTime, currX, currY, newX, newY, currDistance, newDistance);
            
            cheatsAmount[savedTime] += 1;
        }
    }

    //printIntArray(cheatsAmount, MAX_CHEATS);

    for (int i = 100; i < MAX_CHEATS; i++) {
        sum += cheatsAmount[i];
        if (cheatsAmount[i] != 0) {
            printf("%d Cheats that save %d picoseconds\n", cheatsAmount[i], i);
        }
    }

    printf("%llu\n", sum);
    return 0;
}

void printMaze(int * maze, int width, int height) {
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int index = (i * width) + j;
            int curr = maze[index];
            if (curr != -1) {
                printf("%3d ", curr);
            } else {
                printf("### ");
            }
        }

        printf("\n");
    }
    printf("\n");
}


void getDirection(int key, int currX, int currY, int * newX, int * newY, int * distance) {


    int size = 20;

    *newX = currX;
    *newY = currY;

    int tracker = 0;

    //calculate how much we need to offset y
    while (key >= getPyramidWidth(tracker, size)) {
        key -= getPyramidWidth(tracker, size);
        tracker++;
    }

    *newY += tracker - size;

    //what is leftover is what x is once it has been adjusted for the size of the current pyramid width
    //ie, for a width of 5, 0 = -2, 1 = -1, 2 = 0, 3 = 1, 4 = 2
    int pyrWidth = getPyramidWidth(tracker, size);
    int adjustmentAmount = (pyrWidth - 1) / 2;
    *newX += key - adjustmentAmount;
    

    int dx = *newX - currX;
    int dy = *newY - currY;

    *distance = abs(dx) + abs(dy);

    //printf("origY %d new %d\n", currY, *newY);
    //printf("diff %d %d\n", dx, dy);
}

int getPyramidWidth(int tracker, int size) {
    if (tracker < size) {
        return tracker * 2 + 1;
    } else {
        tracker = size - (tracker - size);
        return tracker * 2 + 1;
    }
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