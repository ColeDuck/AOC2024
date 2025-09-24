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
int getTrailHeadScore(int x, int y, int width, int height, char * map);
int toIndex(int x, int y, int width);
int getDirection (int key, int * dx, int * dy);
void printGrid(char * grid, int width, int height);
char getFromGrid(int x, int y, char * grid, int width);
void printIntGrid(int * grid, int width, int height);

typedef struct {
    int x;
    int y;
    int direction; //0 = up, 1 = right, 2 = down, 3 = left
    int elevation;
    int id;
} Head;

void removeHeadFromArray(Head * arr, Head toRemove, int * length);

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

    char * map = readGrid(fptr, &length, &width, &height);

    printGrid(map, width, height);

    printf("%d %d %d", length, width, height);

    //loop and find a 0 to start the trail
    for (int i = 0; i < length; i++) {
        char c = map[i];
        if (c == '0') {
            
            int y = i / width;
            int x = i - (y * width);

            printf("checking out %d %d\n", x, y);

            int add = getTrailHeadScore(x, y, width, height, map);

            printf("add %d\n", add);
            sum += add;
        }
    }

    printf("%llu\n", sum);
    return 0;
}

int getTrailHeadScore(int x, int y, int width, int height, char * map) {
    Head * headArray = malloc(sizeof(Head) * height * width);
    Head firstHead = {x, y, -1, 0, 0};
    headArray[0] = firstHead;
    int endOfArray = 1;

    int * travelledGround = calloc(height * width, sizeof(int));
    travelledGround[toIndex(x, y, width)] = 5;

    int sum = 0;
    int amountOfHeads = 1;
    
    while (endOfArray != 0) {
        //printf("endof %d\n", endOfArray);
        
        Head currHead = headArray[0];

        //printf("Elevation: %d\n", currHead.elevation);
        //printf("checking out %d %d\n", currHead.x, currHead.y);

        if (currHead.elevation == 9) {
            //check that we havent encountered it before
            travelledGround[toIndex(currHead.x, currHead.y, width)] = 3;
            sum++;
            removeHeadFromArray(headArray, currHead, &endOfArray);
            continue;
            
        }

        //if we need to kill a head because it is trying to do a place that has already been seen, than that is a unique trail!
        //if (travelledGround[toIndex(currHead.x, currHead.y, width)] != 5 && travelledGround[toIndex(currHead.x, currHead.y, width)] != 0) {
            //sum++;
            //removeHeadFromArray(headArray, currHead, &endOfArray);
            //continue;
        //}

        if (travelledGround[toIndex(currHead.x, currHead.y, width)] == 0) {
            travelledGround[toIndex(currHead.x, currHead.y, width)] = 1;
        }

        int oppositeDirection = -1;
        if (currHead.direction != -1) {
            oppositeDirection = (currHead.direction + 2) % 4;
        }
        
        for (int i = 0; i < 4; i++) {

            int dx, dy;
            getDirection(i, &dx, &dy);
            int newX = currHead.x + dx;
            int newY = currHead.y + dy;

            if (newX < 0 || newX > width || newY < 0 || newY > height) {continue;}

            //printf("new %d %d\n", newX, newY);

            //don't check direction that is opposite of me!
            if (i == oppositeDirection) {continue;}

            //printf("different direction:)\n");

            //check if we haven't already visited here
            //if (travelledGround[toIndex(newX, newY, width)] != 0) {continue;}

            //printf("we didn't already travel here:)!\n");
        
            //check if new location is 1 higher elevation
            int newElevation = map[toIndex(newX, newY, width)] - '0';
            //printf("new elevation %d\n", newElevation);
            int change = newElevation - currHead.elevation;
            if (change != 1) {continue;}



            //add head
            //printf("adding new head!\n");
            Head newHead = {newX, newY, i, currHead.elevation + 1, amountOfHeads};
            headArray[endOfArray] = newHead;
            endOfArray++;
            amountOfHeads++;
        }

        //kill head
        removeHeadFromArray(headArray, currHead, &endOfArray);
    }
    
    //printIntGrid(travelledGround, width, height);
    return sum;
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

int toIndex(int x, int y, int width) {
    return (y * width) + x;
}

void removeHeadFromArray(Head * arr, Head toRemove, int * length) {

    int removed = 0;
    for (int i = 0; i < *length; i++) {

        if (removed) {
            arr[i-1] = arr[i];
            continue;
        }

        Head currHead = arr[i];
        if (currHead.id == toRemove.id) {
            removed = 1;
        }
    }

    if (removed) {
        *length -= 1;
    }
}

char getFromGrid(int x, int y, char * grid, int width) {
    int index = (width * y) + x;
    return grid[index];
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