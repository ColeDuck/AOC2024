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

uint64_t getTokens(int Ax, int Ay, int Bx, int By, uint64_t Px, uint64_t Py);

int length = 0;
uint64_t sum = 0;
int width = 0;
int height = 0;

int main() {

    clock_t start = clock();

    FILE * fptr = fopen(real, "r");

    if (fptr == NULL) {
        printf("sorry can't open\n");
        return 1;
    }


    int currLength;
    while (1) {
        
        char ** ALine = readLineOfStrings(fptr, &currLength, " ");

        if (ALine == NULL) {break;}

        int Ax = parseInt(ALine[2]);
        int Ay = parseInt(ALine[3]);

        char ** BLine = readLineOfStrings(fptr, &currLength, " ");
        int Bx = parseInt(BLine[2]);
        int By = parseInt(BLine[3]);

        char ** PLine = readLineOfStrings(fptr, &currLength, " ");
        uint64_t Px = (uint64_t)parseInt(PLine[1]);
        uint64_t Py = (uint64_t)parseInt(PLine[2]);

        Px += 10000000000000;
        Py += 10000000000000;

        printf("Px: %llu, Py: %llu\n", Px, Py);
        printf("Ax: %d, Ay: %d\nBx: %d, By: %d\n", Ax, Ay, Bx, By);
        readLineOfStrings(fptr, &currLength, " ");

        uint64_t result = getTokens(Ax, Ay, Bx, By, Px, Py);
        sum += result;
    }



    printf("Sum: %llu\n", sum);










    clock_t end = clock();
    clock_t diff = end - start;
    printf("Total time to execute program: %fseconds\n", (float)diff / CLOCKS_PER_SEC);
    return 0;
}

int parseInt(char * string) {
    int i = 0;
    int sum = 0;
    int num;

    while (1) {
        char c = string[i];
        if (c == '\0') {return sum;}
        num = c - '0';
        if (num >= 0 && num < 10) {
            sum = sum * 10 + num;
        }

        i++;
    }
}


uint64_t getTokens(int Ax, int Ay, int Bx, int By, uint64_t Px, uint64_t Py) {
    if ((Bx * Ay) - (By * Ax) == 0) {printf("it is 0\n");return 0;}

    //check if there are infinite solutions
    if (Px % Ax == 0 && Py % Ay == 0 && (Px / Ax == Py / Ay)) {
        printf("infinite A\n");
        //this means that I think we should just return Px / A? Because that is all it would require.
        return (uint64_t)(Ax / Px);
    }
    if (Px % Bx == 0 && Py % By == 0 && (Px / Bx == Py / By)) {
        printf("infinite B\n");
        return (uint64_t)(Bx / Px);
    }
    
    int64_t num = (Py * Bx - By * Px);
    int64_t dom = (Bx * Ay - By * Ax);

    if (num % dom != 0) {
        printf("Unfortunately, the result is not an integer!\n\n\n");
        return 0;
    }


    printf("Num: %lld, Dom: %lld\n", num, dom);

    int64_t A = num / dom;
    int64_t B = (Px - Ax * A) / Bx;

    printf("Press A %llu times, Press B %llu times!\n", A, B);
    
    //if (A > 100 || B > 100) {printf("Over 100\n"); return 0;}

    

    //let's just check that the answer actually makes sense
    if (A * Ax + B * Bx != Px || A * Ay + B * By != Py) {
        printf("The answer doesn't work.\n\n\n");
        return 0;
    }
    
    printf("Passed! Adding %llu!\n\n", (uint64_t)(A * 3 + B));

    return (uint64_t)(A * 3 + B);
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

    char * pointer  = (char*)(storage + 10);
    for (int i = 0; i < 10; i++) {
        storage[i] = pointer;
        pointer += 100;
    }

    char buffer[1000];

    if (fgets(buffer, sizeof(buffer), fptr) == NULL) {return NULL;}

    storage[0] = strtok(buffer, delimiter);

    int currStorageLength = 1;

    while (1) {
        char * temp = strtok(NULL, delimiter);

        //printf("\n\nTemp: %s\n", temp);
        if (temp == NULL) {
            //printf("I'm null, exiting loop\n");
            break;
        }

        storage[currStorageLength] = temp;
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