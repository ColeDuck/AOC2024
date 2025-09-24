#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

int comp(const void* a,const void* b);
int countAmount(int check, int * arr, int length);
int checkIfSafe(int * report, int length);
int getMul(int index, char * input, int len);
char * removeCharBeforeIndex(char * string, int index, int length);

int enabled = 1;

int main() {
    FILE * fptr = fopen("dayThreeInput.txt", "r");
    char input[1000000];
    int length = 0;

    if (fptr == NULL) {
        printf("sorry can't open\n");
        return 1;
    }

    int c;

    while (length < 1000000) {
        c = fgetc(fptr);
        if (c == EOF) {break;}
        printf("%c", c);
        input[length] = (char)c;
        length++;
    }

    printf("\n\nread\n\n");
    int sum = 0;
    for (int i = 0; i < length; i++) {
        sum += getMul(i, input, length);
    }
    printf("hello?\n");
    printf("%d\n", sum);

    
}

int getMul(int index, char * input, int length) {
    char * afterIndex = removeCharBeforeIndex(input, index, length);

    //check if we need to enable or disable.
    char enableCheck[5];
    char disableCheck[8];
    sscanf(afterIndex, "%4c", enableCheck);
    enableCheck[4] = '\0';
    if (!strcmp(enableCheck, "do()")) {enabled = 1; printf("enabling on %s\n", enableCheck);}
    sscanf(afterIndex, "%7c", disableCheck);
    disableCheck[7] = '\0';
    if (!strcmp(disableCheck, "don't()")) {enabled = 0; printf("disabling on %s\n", disableCheck);}
    
    if (enabled == 0) {free(afterIndex); return 0;}


    int numOne;
    int numTwo;
    char beginning[5];
    char comma;
    char endBracket;
    sscanf(afterIndex, "%4c%d%c%d%c", beginning, &numOne, &comma, &numTwo, &endBracket);
    free(afterIndex);

    

    if (strcmp(beginning, "mul(")) {return 0;}
    if (comma != ',') {return 0;}
    if (endBracket != ')') {return 0;}
    return numOne * numTwo;
}

char * removeCharBeforeIndex(char * string, int index, int length) {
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

int countAmount(int check, int * arr, int length) {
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