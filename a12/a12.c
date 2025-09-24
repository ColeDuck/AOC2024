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
int toX(int index);
int toY(int index);
int getDirection (int key, int * dx, int * dy);
void printIntGrid(int * grid, int width, int height);
void printGrid(char * grid, int width, int height);
void shiftOver(int * arr, int * size);

int fillRegion(char id, int * checked, char * grid, int s);
void add(int * grid, int * checked, int num, int * size);



int length = 0;
uint64_t sum = 0;
int width = 0;
int height = 0;

// 0 = not initialized, -1 = no wall, 1 = wall, 2 = marked wall
typedef struct {
    int x;
    int y;
    int upWall;
    int rightWall;
    int downWall;
    int leftWall;
} WallGridCell;

int calculateSides(WallGridCell ** cells);
void wall(int x, int y, int direction, WallGridCell ** cells);

int main() {

    clock_t start = clock();

    FILE * fptr = fopen(real, "r");

    if (fptr == NULL) {
        printf("sorry can't open\n");
        return 1;
    }

    char * input = readGrid(fptr);
    printf("%d %d %d\n", length, width, height);
    int * checked = calloc(width * height, sizeof(int));

    for (int i = 0; i < length; i++) {
        if (checked[i] == 1) {continue;}

        char currChar = input[i];
        //printf("Checking id %c at %d %d!\n", currChar, toX(i), toY(i));
        int result = fillRegion(currChar, checked, input, i);
        sum += result;
    }

    printf("Sum: %d\n", sum);


    clock_t end = clock();
    clock_t diff = end - start;
    printf("Total time to execute program: %fseconds\n", (float)diff / CLOCKS_PER_SEC);


    return 0;
}


int fillRegion(char id, int * checked, char * grid, int s) {

    int * toCheck = malloc(sizeof(int) * width * height);

    //allocate enough room for an array of pointers of width * height amount
    WallGridCell ** cells = calloc(width * height, sizeof(*cells));
    WallGridCell * data = calloc(width * height, sizeof(WallGridCell));

    //now loop through each possible pointer and allocate room for them, too
    for (int i = 0; i < width * height; i++) {
        cells[i] = &data[i];
    }

    toCheck[0] = s;
    int toCheckSize = 1;

    int totalArea = 0;
    int totalPerimeter = 0;

    //loop until there is no where left to check
    while (toCheckSize > 0) {
        //printIntArray(toCheck, toCheckSize);

        //curr is our index!
        int curr = toCheck[0];

        //if we already checked this square then delete and move onto the next
        if (checked[curr] == 1) {
            shiftOver(toCheck, &toCheckSize);
            continue;
        }

        totalArea++;

        //convert to coordinates
        int cx = toX(curr);
        int cy = toY(curr);

        //printf("At %d %d\n", cx, cy);

        //mark that we have checked this area
        checked[curr] = 1;
        
        //check each direction for neighbours and add them if we havent looked at them yet
        int neighbours = 0;
        for (int i = 0; i < 4; i++) {
            //calculate new square
            int dx;
            int dy;
            getDirection(i, &dx, &dy);
            int nx = cx + dx;
            int ny = cy + dy;
            
            //ignore if we are out of bounds
            if (nx < 0 || nx >= width || ny < 0 || ny >= height) {
                wall(cx, cy, i, cells);

                continue;
            }

            //ignore if what we are looking at is not the same as the curr char
            if (grid[toIndex(nx, ny)] != id) {wall(cx, cy, i, cells); continue;}

            //if we passed, then increase our neighbours
            neighbours++;

            //now we are going to add a new marker at the direction we just looked
            if (checked[toIndex(nx, ny)] == 1) {continue;}

            toCheck[toCheckSize] = toIndex(nx, ny);
            toCheckSize++;
        }

        //of the four directions, if it isn't a neighbour, then it is a wall. So, therefore, this.
        totalPerimeter += abs(neighbours - 4);
        //printf("%d %d has %d neighbours, adding %d\n", cx, cy, neighbours, abs(neighbours - 4));
        //shift everything over by one
        shiftOver(toCheck, &toCheckSize);
    }

    int totalSides = calculateSides(cells);

    free(data);
    free(cells);

    //printf("id %c has %d sides and %d area\n", id, totalSides, totalArea);
    return totalSides * totalArea;
}

int calculateSides(WallGridCell ** cells) {

    int sides = 0;

    for (int i = 0; i < width * height; i++) {
        WallGridCell * curr = cells[i];

        //are we initialized
        if (curr->downWall == 0) {continue;}

        //we are initialized.
        //up wall
        if (curr->upWall == 1) {
            int marked = 0;
            curr->upWall = 2;
            int x = toX(i);


            //check left
            int nx = x - 1;
            if (!(nx < 0)) {
                if (cells[i-1]->upWall == 2) {marked = 1;}
            }
            
            //check right
            nx = x + 1;
            if (!(nx >= width)) {
                if (cells[i+1]->upWall == 2) {marked = 1;}
            }  

            //if we neither of the sides around us are marked, then this is a unique wall!
            if (marked == 0) {
                sides++;
            }
        }

        //right wall
        if (curr->rightWall == 1) {
            int marked = 0;
            curr->rightWall = 2;
            int y = toY(i);
            
            //check up
            int ny = y - 1;
            if (!(ny < 0)) {
                if (cells[i - width]->rightWall == 2) {
                    marked = 1;
                }
            }

            //check down
            ny = y + 1;
            if (!(ny >= height)) {
                if (cells[i+width]->rightWall == 2) {
                    marked = 1;
                }
            }
            
            //if we neither of the sides around us are marked, then this is a unique wall!
            if (marked == 0) {
                sides++;
            }
        }

        //down wall
        if (curr->downWall == 1) {
            int marked = 0;
            curr->downWall = 2;
            int x = toX(i);


            //check left
            int nx = x - 1;
            if (!(nx >= width)) {
                if (cells[i-1]->downWall == 2) {marked = 1;}
            }
            
            //check right
            nx = x + 1;
            if (!(nx >= width)) {
                if (cells[i+1]->downWall == 2) {marked = 1;}
            }  
             
            //if we neither of the sides around us are marked, then this is a unique wall!
            if (marked == 0) {
                sides++;
            }
        }

        //left wall
        if (curr->leftWall == 1) {
            //printf("%d %d me has left wall. checking up and down!\n", toX(i), toY(i));
            int marked = 0;
            curr->leftWall = 2;
            int y = toY(i);
            
            //check up
            int ny = y - 1;
            if (!(ny < 0)) {
                //printf("up has %d!!\n", cells[i-width]->leftWall);
                if (cells[i - width]->leftWall == 2) {
                    marked = 1;
                }
            }

            //check down
            ny = y + 1;
            if (!(ny >= height)) {
                //printf("down has %d!!\n", cells[i+width]->leftWall);
                if (cells[i+width]->leftWall == 2) {
                    marked = 1;
                }
            }
            
            //if we neither of the sides around us are marked, then this is a unique wall!
            if (marked == 0) {
                sides++;
            }
        }
    }

    return sides;
}


void wall(int x, int y, int direction, WallGridCell ** cells) {
    int index = toIndex(x,y);
    WallGridCell * curr = malloc(sizeof(WallGridCell));
    //printf("x%d y%d\n", x, y);
    //printf("checking index %d\n", index);
    //check if already exists
    if (x < 0 || x >= width || y < 0 || y >= height) {
        curr = cells[index];
    }
    else if (cells[index]->downWall == 0) {
        //doesnt exist
        WallGridCell new = {x, y, -1, -1, -1, -1};
        *curr = new;
        cells[index] = curr;
    } else {
        curr = cells[index];
    }

    //set the direction we are facing to be a wall
    if (direction == 0) {
        curr->upWall = 1;
    } else if (direction == 1) {
        curr->rightWall = 1;
    } else if (direction == 2) {
        curr->downWall = 1;
    } else if (direction == 3) {
        curr->leftWall = 1;
    }
}

void shiftOver(int * arr, int * size) {
    for (int i = 1; i < *size; i++) {
        arr[i - 1] = arr[i];
    }

    *size -= 1;
}

void add(int * grid, int * checked, int index, int * size) {
    if (checked[index] == 0) {
        printf("adding at %d %d\n", toX(index), toY(index));
        //insert x y at end
        grid[*size] = index;
        *size += 1;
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