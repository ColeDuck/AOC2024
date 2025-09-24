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

typedef struct {
    int x;
    int y;
    int vx;
    int vy;
} Robot;

void moveRobots(Robot * robots, int length, int ** isRobot);
int length = 0;
uint64_t sum = 0;
int width = 101;
int height = 103;

int main() {

    clock_t start = clock();

    FILE * fptr = fopen(real, "r");

    if (fptr == NULL) {
        printf("sorry can't open\n");
        return 1;
    }

    int length;
    int iterations = 100;

    int topLeft = 0;
    int topRight = 0;
    int bottomRight = 0;
    int bottomLeft = 0;
    printf("mod: %d\n", mod(7, 11));

    Robot * robots = NULL;
    int robotLength = 0;

    int * isRobotThere = calloc(width * height, sizeof(int));

    while (1) {

        char ** currLines = readLineOfStrings(fptr, &length, ", ");

        if (currLines == NULL) {break;}
        robots = realloc(robots, sizeof(Robot) * (robotLength + 1));

        //printf("%d\n", parseInt(currLines[0]));

        
        Robot myRobot = {0,0,0,0};
        

        myRobot.x = parseInt(currLines[0]);
        myRobot.y = parseInt(currLines[1]);
        myRobot.vx = parseInt(currLines[2]);
        myRobot.vy = parseInt(currLines[3]);
        //printf("adding new robot: %d %d\n", myRobot.x, myRobot.y);

        
        robots[robotLength] = myRobot;
        robotLength++;

        //free currLines
        free(currLines);
    }

    int done = 0;
    for (int i = 1; i < 1000000; i++) {
        moveRobots(robots, robotLength, &isRobotThere);
        //check if there is a vertical line of robots greater than 10

        /*
        if (i > 6873) {
            printIntGrid(isRobotThere, width, height);
            printf("^^^ i: %d\n", i);
        }

        if (i > 6880) {
            break;
        }
        */
        
        for (int x = 0; x < width && done == 0; x++) {
            //move down the x
            int robotsInARow = 0;
            for (int y = 0; y < height && done == 0; y++) {
                if (robotsInARow > 5) {
                    printIntGrid(isRobotThere, width, height);
                    printf("CURRENT ITERATIONS IS: %d\n\n", i);
                    done = 1;
                }

                if (isRobotThere[toIndex(x, y)] == 1) {
                    robotsInARow++;
                } else {
                    robotsInARow = 0;
                }
            }
        }

        done = 0;

        
    }

    printf("Sum: %d\n", sum);










    clock_t end = clock();
    clock_t diff = end - start;
    printf("Total time to execute program: %fseconds\n", (float)diff / CLOCKS_PER_SEC);
    return 0;
}

void moveRobots(Robot * robots, int length, int ** isRobot) {

    free(*isRobot);
    *isRobot = calloc(width * height, sizeof(int));

    for (int i = 0; i < length; i++) {
        Robot currRobot = robots[i];
        //printf("looking at %d %d\n", currRobot.x, currRobot.y);
        Robot newRobot = {currRobot.x, currRobot.y, currRobot.vx, currRobot.vy};

        newRobot.x = mod(newRobot.x + newRobot.vx, width);
        newRobot.y = mod(newRobot.y + newRobot.vy, height);

        robots[i] = newRobot;

        //printf("adding to index %d\n", toIndex(newRobot.x, newRobot.y));

        (*isRobot)[toIndex(newRobot.x, newRobot.y)] = 1;
    }
}













int mod(int num, int m) {
    int n = num % m;
    //if num is positive then just return mod
    if (n >= 0) {
        return n;
    } else {
        return n + m;
    }
}

int parseInt(char * string) {
    int i = 0;
    int sum = 0;
    int num;
    int negative = 1;

    while (1) {
        char c = string[i];
        if (c == '\0') {return sum * negative;}
        if (c == '-') {negative = -1;}
        num = c - '0';
        if (num >= 0 && num < 10) {
            sum = sum * 10 + num;
        }

        i++;
    }
}

void shiftOver(int * arr, int * size) {
    for (int i = 1; i < *size; i++) {
        arr[i - 1] = arr[i];
    }

    *size -= 1;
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
            if (grid[toIndex(j, i)] == 1) {
                printf("# ");
            } else {
                printf(". ");
            }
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
    //top left
    } else if (key == 4) {
        *dx = -1;
        *dy = -1;
    }
    //top right
    else if (key == 5) {
        *dx = 1;
        *dy = -1;
    }
    //bottom left
    else if (key == 6) {
        *dx = -1;
        *dy = 1;
    } 
    //bottom right
    else if (key == 7) {
        *dx = 1;
        *dy = 1;
    }
}

int toIndex(int x, int y) {
    return (y * width) + x;
}

int toX(int index) {
    return index - (width * (index / width));
}

int toY(int index) {
    return index / width;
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
    int maxLength = stringLength - index;
    char * returned = malloc(maxLength + 1);
    if (returned == NULL) {
        printf("I'm null for some reason\n");
        return malloc(1);
    }
    for (int i = index; i < stringLength; i++) {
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

char ** readLineOfStrings(FILE * fptr, int * arrLength, char * delimiter) {
    char ** storage = malloc(sizeof(char *) * 10 + sizeof(char) * 10 * 100);

    char * p  = (char*)(storage + 10);
    for (int i = 0; i < 10; i++) {
        storage[i] = p;
        p += 100;
    }

    char buffer[1000];

    if (fgets(buffer, sizeof(buffer), fptr) == NULL) {return NULL;}

    //storage[0] = strtok(buffer, delimiter);
    strncpy(storage[0], strtok(buffer, delimiter), 100);

    int currStorageLength = 1;

    while (1) {
        char * temp = strtok(NULL, delimiter);

        //printf("\n\nTemp: %s\n", temp);
        if (temp == NULL) {
            //printf("I'm null, exiting loop\n");
            break;
        }

        //storage[currStorageLength] = temp;
        strncpy(storage[currStorageLength], temp, 100);
        currStorageLength++;
    }

    *arrLength = currStorageLength;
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